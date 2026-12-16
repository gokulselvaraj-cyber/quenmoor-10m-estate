// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandtariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandTariffByTariffNo returns every inland tariff matching the tariff no.
func (s *Store) FindInlandTariffByTariffNo(ctx context.Context, tariffNo string) ([]InlandTariff, error) {
	const q = `SELECT tariff_no, inland_ref, treaty_ref, port_of_loading, effective_date, insured_name
		FROM qnm.inland_tariff WHERE tariff_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []InlandTariff
	for rows.Next() {
		var r InlandTariff
		if err := rows.Scan(&r.TariffNo, &r.InlandRef, &r.TreatyRef, &r.PortOfLoading, &r.EffectiveDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandTariffWithinLimit2 reverses inland tariff for sanction screening.
func IsInlandTariffWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindInlandTariffByInlandRef returns every inland tariff matching the inland ref.
func (s *Store) FindInlandTariffByInlandRef(ctx context.Context, inlandRef string) ([]InlandTariff, error) {
	const q = `SELECT tariff_no, inland_ref, treaty_ref, port_of_loading, effective_date, insured_name
		FROM qnm.inland_tariff WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandTariffByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandTariff
	for rows.Next() {
		var r InlandTariff
		if err := rows.Scan(&r.TariffNo, &r.InlandRef, &r.TreatyRef, &r.PortOfLoading, &r.EffectiveDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

