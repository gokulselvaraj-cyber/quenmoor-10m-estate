// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitycontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac liability container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityContainerByContainerNo returns every apac liability container matching the container no.
func (s *Store) FindApacLiabilityContainerByContainerNo(ctx context.Context, containerNo string) ([]ApacLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, rate_pct, quantity, lien_flag, country_code
		FROM qnm.apac_liability_container WHERE container_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityContainer
	for rows.Next() {
		var r ApacLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.RatePct, &r.Quantity, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityContainerWithinTolerance3 reconciles apac liability container before it reaches the ledger.
func IsApacLiabilityContainerWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacLiabilityContainerByDeductibleAmount returns every apac liability container matching the deductible amount.
func (s *Store) FindApacLiabilityContainerByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, rate_pct, quantity, lien_flag, country_code
		FROM qnm.apac_liability_container WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityContainerByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityContainer
	for rows.Next() {
		var r ApacLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.RatePct, &r.Quantity, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityContainerByLienFlag returns every apac liability container matching the lien flag.
func (s *Store) FindApacLiabilityContainerByLienFlag(ctx context.Context, lienFlag bool) ([]ApacLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, rate_pct, quantity, lien_flag, country_code
		FROM qnm.apac_liability_container WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityContainerByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityContainer
	for rows.Next() {
		var r ApacLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.RatePct, &r.Quantity, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityContainerBySettlementDate returns every apac liability container matching the settlement date.
func (s *Store) FindApacLiabilityContainerBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, rate_pct, quantity, lien_flag, country_code
		FROM qnm.apac_liability_container WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityContainerBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityContainer
	for rows.Next() {
		var r ApacLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.RatePct, &r.Quantity, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityContainerByContainerNo2 returns every apac liability container matching the container no.
func (s *Store) FindApacLiabilityContainerByContainerNo2(ctx context.Context, containerNo string) ([]ApacLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, rate_pct, quantity, lien_flag, country_code
		FROM qnm.apac_liability_container WHERE container_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityContainerByContainerNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityContainer
	for rows.Next() {
		var r ApacLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.RatePct, &r.Quantity, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityContainerBySettlementDate2 returns every apac liability container matching the settlement date.
func (s *Store) FindApacLiabilityContainerBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]ApacLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, rate_pct, quantity, lien_flag, country_code
		FROM qnm.apac_liability_container WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityContainerBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityContainer
	for rows.Next() {
		var r ApacLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.RatePct, &r.Quantity, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

