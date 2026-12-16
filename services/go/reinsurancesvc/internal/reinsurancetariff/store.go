// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceTariffByTariffNo returns every reinsurance tariff matching the tariff no.
func (s *Store) FindReinsuranceTariffByTariffNo(ctx context.Context, tariffNo string) ([]ReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct
		FROM qnm.reinsurance_tariff WHERE tariff_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTariff
	for rows.Next() {
		var r ReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.ContactEmail, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceTariffWithinLimit2 extracts reinsurance tariff so finance can reconcile.
func IsReinsuranceTariffWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindReinsuranceTariffByContactEmail returns every reinsurance tariff matching the contact email.
func (s *Store) FindReinsuranceTariffByContactEmail(ctx context.Context, contactEmail string) ([]ReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct
		FROM qnm.reinsurance_tariff WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTariffByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTariff
	for rows.Next() {
		var r ReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.ContactEmail, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceTariffByTariffNo2 returns every reinsurance tariff matching the tariff no.
func (s *Store) FindReinsuranceTariffByTariffNo2(ctx context.Context, tariffNo string) ([]ReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct
		FROM qnm.reinsurance_tariff WHERE tariff_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTariff
	for rows.Next() {
		var r ReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.ContactEmail, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceTariffWithinTolerance4 approves reinsurance tariff for the monthly bordereau.
func IsReinsuranceTariffWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindReinsuranceTariffBySurveyorRef returns every reinsurance tariff matching the surveyor ref.
func (s *Store) FindReinsuranceTariffBySurveyorRef(ctx context.Context, surveyorRef string) ([]ReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct
		FROM qnm.reinsurance_tariff WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTariffBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTariff
	for rows.Next() {
		var r ReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.ContactEmail, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

