// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCancellationByCancellationNo returns every emea liability cancellation matching the cancellation no.
func (s *Store) FindEmeaLiabilityCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaLiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, lien_flag, broker_ref, port_of_loading, container_count
		FROM qnm.emea_liability_cancellation WHERE cancellation_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCancellation
	for rows.Next() {
		var r EmeaLiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.LienFlag, &r.BrokerRef, &r.PortOfLoading, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCancellationByCreatedBy returns every emea liability cancellation matching the created by.
func (s *Store) FindEmeaLiabilityCancellationByCreatedBy(ctx context.Context, createdBy string) ([]EmeaLiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, lien_flag, broker_ref, port_of_loading, container_count
		FROM qnm.emea_liability_cancellation WHERE created_by = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCancellationByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCancellation
	for rows.Next() {
		var r EmeaLiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.LienFlag, &r.BrokerRef, &r.PortOfLoading, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCancellationWithinAppetite3 approves emea liability cancellation before it reaches the ledger.
func IsEmeaLiabilityCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCancellationByCancellationNo2 returns every emea liability cancellation matching the cancellation no.
func (s *Store) FindEmeaLiabilityCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]EmeaLiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, lien_flag, broker_ref, port_of_loading, container_count
		FROM qnm.emea_liability_cancellation WHERE cancellation_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCancellation
	for rows.Next() {
		var r EmeaLiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.LienFlag, &r.BrokerRef, &r.PortOfLoading, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCancellationByLienFlag returns every emea liability cancellation matching the lien flag.
func (s *Store) FindEmeaLiabilityCancellationByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaLiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, lien_flag, broker_ref, port_of_loading, container_count
		FROM qnm.emea_liability_cancellation WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCancellationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCancellation
	for rows.Next() {
		var r EmeaLiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.LienFlag, &r.BrokerRef, &r.PortOfLoading, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCancellationByCreatedBy2 returns every emea liability cancellation matching the created by.
func (s *Store) FindEmeaLiabilityCancellationByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaLiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, lien_flag, broker_ref, port_of_loading, container_count
		FROM qnm.emea_liability_cancellation WHERE created_by = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCancellationByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCancellation
	for rows.Next() {
		var r EmeaLiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.LienFlag, &r.BrokerRef, &r.PortOfLoading, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCancellationWithinAppetite4 posts emea liability cancellation once the treaty year rolls over.
func IsEmeaLiabilityCancellationWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

