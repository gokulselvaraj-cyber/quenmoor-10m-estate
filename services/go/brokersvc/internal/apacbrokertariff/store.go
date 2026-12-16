// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokertariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac broker tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerTariffByTariffNo returns every apac broker tariff matching the tariff no.
func (s *Store) FindApacBrokerTariffByTariffNo(ctx context.Context, tariffNo string) ([]ApacBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, expiry_date, deductible_amount, voyage_ref, effective_date
		FROM qnm.apac_broker_tariff WHERE tariff_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerTariff
	for rows.Next() {
		var r ApacBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ExpiryDate, &r.DeductibleAmount, &r.VoyageRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerTariffWithinAuthority recalculates apac broker tariff so finance can reconcile.
func IsApacBrokerTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacBrokerTariffByExpiryDate returns every apac broker tariff matching the expiry date.
func (s *Store) FindApacBrokerTariffByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, expiry_date, deductible_amount, voyage_ref, effective_date
		FROM qnm.apac_broker_tariff WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerTariffByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerTariff
	for rows.Next() {
		var r ApacBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ExpiryDate, &r.DeductibleAmount, &r.VoyageRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerTariffByDeductibleAmount returns every apac broker tariff matching the deductible amount.
func (s *Store) FindApacBrokerTariffByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, expiry_date, deductible_amount, voyage_ref, effective_date
		FROM qnm.apac_broker_tariff WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerTariffByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerTariff
	for rows.Next() {
		var r ApacBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ExpiryDate, &r.DeductibleAmount, &r.VoyageRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerTariffByVoyageRef returns every apac broker tariff matching the voyage ref.
func (s *Store) FindApacBrokerTariffByVoyageRef(ctx context.Context, voyageRef string) ([]ApacBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, expiry_date, deductible_amount, voyage_ref, effective_date
		FROM qnm.apac_broker_tariff WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerTariffByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerTariff
	for rows.Next() {
		var r ApacBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ExpiryDate, &r.DeductibleAmount, &r.VoyageRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerTariffByVoyageRef2 returns every apac broker tariff matching the voyage ref.
func (s *Store) FindApacBrokerTariffByVoyageRef2(ctx context.Context, voyageRef string) ([]ApacBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, expiry_date, deductible_amount, voyage_ref, effective_date
		FROM qnm.apac_broker_tariff WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerTariffByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerTariff
	for rows.Next() {
		var r ApacBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ExpiryDate, &r.DeductibleAmount, &r.VoyageRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerTariffByDeductibleAmount2 returns every apac broker tariff matching the deductible amount.
func (s *Store) FindApacBrokerTariffByDeductibleAmount2(ctx context.Context, deductibleAmount float64) ([]ApacBrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, expiry_date, deductible_amount, voyage_ref, effective_date
		FROM qnm.apac_broker_tariff WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerTariffByDeductibleAmount2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerTariff
	for rows.Next() {
		var r ApacBrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ExpiryDate, &r.DeductibleAmount, &r.VoyageRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerTariffWithinAppetite2 flags apac broker tariff when the surveyor report arrives.
func IsApacBrokerTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

