// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    template <coordinates_c coordT>
    class CoordinateMap {
      public:
        // a set of coordinates
        using coordinates_type = coordT;
        // the dimension of the physical space
        static constexpr int dim = coordinates_type::dim;
        // a point
        using point_type = point_t<dim>;

      private:
        // alias {dim} for internal purposes
        static constexpr int D = dim;
        // a map between points and their coordinates
        using point_coordinates_type =
            std::unordered_map<point_type, coordinates_type, utilities::hash_function<point_type>>;

      public:
        // constructor
        constexpr CoordinateMap() : _point_coordinates() {}

        // constructor for change of coordinates
        template <coordinates_c otherCoordT>
        requires(coordT::dim == otherCoordT::dim)
        constexpr CoordinateMap(const CoordinateMap<otherCoordT> & other_coord_map) :
            _point_coordinates()
        {
            // loop on the points and coordinates of the other coordinate map
            for (const auto & [point, coord] : other_coord_map) {
                // store the same point with the transformed coordinates
                insert(point, transform_coordinates<coordT>(coord));
            }
        }

        // destructor
        constexpr ~CoordinateMap() = default;

      private:
        // delete copy constructor
        constexpr CoordinateMap(const CoordinateMap<coordT> &) = delete;

        // delete move constructor
        constexpr CoordinateMap(CoordinateMap<coordT> &&) noexcept = delete;

        // delete assignment operator
        constexpr void operator=(const CoordinateMap<coordT> &) = delete;

        // delete move assignment operator
        constexpr void operator=(CoordinateMap<coordT> &&) noexcept = delete;

      public:
        // insert {point} with coordinates {coord}
        // NOTE: unlike {std::map::insert}, inserting a point that is already in the map is an error
        constexpr auto insert(const point_type & point, const coordinates_type & coord) -> void
        {
            // record the new point-coordinates pair
            auto ret = _point_coordinates.emplace(point, coord);

            // if the point was not inserted, then it is a duplicate
            if (ret.second == false) {
                // report
                journal::firewall_t firewall("geometry::CoordinateMap::insert");
                firewall << journal::at(__HERE__)
                         << "Duplicate coordinates for same point in coordinate map."
                         << journal::endl;
                // do not allow duplicates for now
                assert(false);
            }

            // all done
            return;
        }

        // fetch the coordinates at point {point}
        constexpr auto coordinates(const point_type & point) const -> const coordinates_type &
        {
            // look-up the coordinates of the point in the map
            return _point_coordinates.at(point);
        }

        // get the zero coordinates
        constexpr auto origin() const -> coordinates_type { return coordinates_type{}; }

        // get the coordinates of the midpoint between {point_a} and {point_b}
        constexpr auto midpoint(const point_type & point_a, const point_type & point_b) const
            -> coordinates_type
        {
            // easy enough
            return coordinates(point_a) + 0.5 * (coordinates(point_b) - coordinates(point_a));
        }

        // support for ranged for loops
        constexpr auto begin() const { return std::begin(_point_coordinates); }
        constexpr auto end() const { return std::end(_point_coordinates); }

      private:
        // the coordinates of all points
        point_coordinates_type _point_coordinates;
    };

}    // namespace mito


// end of file
