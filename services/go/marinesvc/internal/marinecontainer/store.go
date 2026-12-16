// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineContainerByContainerNo returns every marine container matching the container no.
func (s *Store) FindMarineContainerByContainerNo(ctx context.Context, containerNo string) ([]MarineContainer, error) {
	const q = `SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount
		FROM qnm.marine_container WHERE container_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []MarineContainer
	for rows.Next() {
		var r MarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineContainerWithinLimit4 recalculates marine container once the treaty year rolls over.
func IsMarineContainerWithinLimit4(amount float64, ceiling float64) bool {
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

// FindMarineContainerByContainerNo2 returns every marine container matching the container no.
func (s *Store) FindMarineContainerByContainerNo2(ctx context.Context, containerNo string) ([]MarineContainer, error) {
	const q = `SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount
		FROM qnm.marine_container WHERE container_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineContainerByContainerNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineContainer
	for rows.Next() {
		var r MarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineContainerByVoyageRef returns every marine container matching the voyage ref.
func (s *Store) FindMarineContainerByVoyageRef(ctx context.Context, voyageRef string) ([]MarineContainer, error) {
	const q = `SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount
		FROM qnm.marine_container WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineContainerByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []MarineContainer
	for rows.Next() {
		var r MarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineContainerWithinAuthority2 posts marine container for the claims handler queue.
func IsMarineContainerWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineContainerWithinTolerance5 validates marine container for the monthly bordereau.
func IsMarineContainerWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindMarineContainerByGrossAmount returns every marine container matching the gross amount.
func (s *Store) FindMarineContainerByGrossAmount(ctx context.Context, grossAmount float64) ([]MarineContainer, error) {
	const q = `SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount
		FROM qnm.marine_container WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineContainerByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineContainer
	for rows.Next() {
		var r MarineContainer
		if err := rows.Scan(&r.ContainerNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

