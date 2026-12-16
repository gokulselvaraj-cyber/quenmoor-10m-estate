// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokertariff

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea broker tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerTariffByTariffNo returns every emea broker tariff matching the tariff no.
func (s *Store) FindEmeaBrokerTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, vessel_name, gross_amount, reserve_amount, gross_weight_kg
		FROM qnm.emea_broker_tariff WHERE tariff_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerTariff
	for rows.Next() {
		var r EmeaBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.VesselName, &r.GrossAmount, &r.ReserveAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerTariffByTariffNo2 returns every emea broker tariff matching the tariff no.
func (s *Store) FindEmeaBrokerTariffByTariffNo2(ctx context.Context, tariffNo string) ([]EmeaBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, vessel_name, gross_amount, reserve_amount, gross_weight_kg
		FROM qnm.emea_broker_tariff WHERE tariff_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerTariff
	for rows.Next() {
		var r EmeaBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.VesselName, &r.GrossAmount, &r.ReserveAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

