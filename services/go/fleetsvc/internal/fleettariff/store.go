// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleettariff

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads fleet tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetTariffByTariffNo returns every fleet tariff matching the tariff no.
func (s *Store) FindFleetTariffByTariffNo(ctx context.Context, tariffNo string) ([]FleetTariff, error) {
	const q = `SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref
		FROM qnm.fleet_tariff WHERE tariff_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []FleetTariff
	for rows.Next() {
		var r FleetTariff
		if err := rows.Scan(&r.TariffNo, &r.FleetRef, &r.SumInsured, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetTariffByTariffNo2 returns every fleet tariff matching the tariff no.
func (s *Store) FindFleetTariffByTariffNo2(ctx context.Context, tariffNo string) ([]FleetTariff, error) {
	const q = `SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref
		FROM qnm.fleet_tariff WHERE tariff_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetTariff
	for rows.Next() {
		var r FleetTariff
		if err := rows.Scan(&r.TariffNo, &r.FleetRef, &r.SumInsured, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

