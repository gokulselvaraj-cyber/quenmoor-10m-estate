// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityContainerByContainerNo returns every liability container matching the container no.
func (s *Store) FindLiabilityContainerByContainerNo(ctx context.Context, containerNo string) ([]LiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code
		FROM qnm.liability_container WHERE container_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityContainer
	for rows.Next() {
		var r LiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.InsuredName, &r.LienFlag, &r.Remarks, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityContainerWithinTolerance4 extracts liability container for the quarter-end accrual.
func IsLiabilityContainerWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsLiabilityContainerWithinLimit2 recalculates liability container once the treaty year rolls over.
func IsLiabilityContainerWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindLiabilityContainerByPerilCode returns every liability container matching the peril code.
func (s *Store) FindLiabilityContainerByPerilCode(ctx context.Context, perilCode string) ([]LiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code
		FROM qnm.liability_container WHERE peril_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityContainerByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityContainer
	for rows.Next() {
		var r LiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.InsuredName, &r.LienFlag, &r.Remarks, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

