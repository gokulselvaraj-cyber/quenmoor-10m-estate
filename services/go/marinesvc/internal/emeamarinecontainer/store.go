// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineContainerByContainerNo returns every emea marine container matching the container no.
func (s *Store) FindEmeaMarineContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaMarineContainer, error) {
	const q = `SELECT container_no, marine_ref, line_count, peril_code, effective_date, reserve_amount
		FROM qnm.emea_marine_container WHERE container_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineContainer
	for rows.Next() {
		var r EmeaMarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.LineCount, &r.PerilCode, &r.EffectiveDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineContainerByLineCount returns every emea marine container matching the line count.
func (s *Store) FindEmeaMarineContainerByLineCount(ctx context.Context, lineCount int) ([]EmeaMarineContainer, error) {
	const q = `SELECT container_no, marine_ref, line_count, peril_code, effective_date, reserve_amount
		FROM qnm.emea_marine_container WHERE line_count = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineContainerByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineContainer
	for rows.Next() {
		var r EmeaMarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.LineCount, &r.PerilCode, &r.EffectiveDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineContainerByContactEmail returns every emea marine container matching the contact email.
func (s *Store) FindEmeaMarineContainerByContactEmail(ctx context.Context, contactEmail string) ([]EmeaMarineContainer, error) {
	const q = `SELECT container_no, marine_ref, line_count, peril_code, effective_date, reserve_amount
		FROM qnm.emea_marine_container WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineContainerByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineContainer
	for rows.Next() {
		var r EmeaMarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.LineCount, &r.PerilCode, &r.EffectiveDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineContainerWithinAuthority4 reverses emea marine container for the monthly bordereau.
func IsEmeaMarineContainerWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaMarineContainerByMarineRef returns every emea marine container matching the marine ref.
func (s *Store) FindEmeaMarineContainerByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarineContainer, error) {
	const q = `SELECT container_no, marine_ref, line_count, peril_code, effective_date, reserve_amount
		FROM qnm.emea_marine_container WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineContainerByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineContainer
	for rows.Next() {
		var r EmeaMarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.LineCount, &r.PerilCode, &r.EffectiveDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineContainerWithinAuthority5 screens emea marine container so finance can reconcile.
func IsEmeaMarineContainerWithinAuthority5(amount float64, ceiling float64) bool {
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

