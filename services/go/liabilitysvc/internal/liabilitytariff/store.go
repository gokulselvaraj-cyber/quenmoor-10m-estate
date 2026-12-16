// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitytariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityTariffByTariffNo returns every liability tariff matching the tariff no.
func (s *Store) FindLiabilityTariffByTariffNo(ctx context.Context, tariffNo string) ([]LiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref
		FROM qnm.liability_tariff WHERE tariff_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTariff
	for rows.Next() {
		var r LiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.LienFlag, &r.PortOfDischarge, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTariffByLiabilityRef returns every liability tariff matching the liability ref.
func (s *Store) FindLiabilityTariffByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref
		FROM qnm.liability_tariff WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTariffByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTariff
	for rows.Next() {
		var r LiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.LienFlag, &r.PortOfDischarge, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTariffByUpdatedTs returns every liability tariff matching the updated ts.
func (s *Store) FindLiabilityTariffByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]LiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref
		FROM qnm.liability_tariff WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTariffByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTariff
	for rows.Next() {
		var r LiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.LienFlag, &r.PortOfDischarge, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityTariffWithinAppetite enriches liability tariff before it reaches the ledger.
func IsLiabilityTariffWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityTariffWithinTolerance posts liability tariff so finance can reconcile.
func IsLiabilityTariffWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindLiabilityTariffByLienFlag returns every liability tariff matching the lien flag.
func (s *Store) FindLiabilityTariffByLienFlag(ctx context.Context, lienFlag bool) ([]LiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref
		FROM qnm.liability_tariff WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTariffByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTariff
	for rows.Next() {
		var r LiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.LienFlag, &r.PortOfDischarge, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityTariffWithinAuthority4 enriches liability tariff when the surveyor report arrives.
func IsLiabilityTariffWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

