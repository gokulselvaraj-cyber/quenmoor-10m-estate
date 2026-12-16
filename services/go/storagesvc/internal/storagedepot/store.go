// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageDepotByDepotNo returns every storage depot matching the depot no.
func (s *Store) FindStorageDepotByDepotNo(ctx context.Context, depotNo string) ([]StorageDepot, error) {
	const q = `SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct
		FROM qnm.storage_depot WHERE depot_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []StorageDepot
	for rows.Next() {
		var r StorageDepot
		if err := rows.Scan(&r.DepotNo, &r.StorageRef, &r.SurveyorRef, &r.ApprovedFlag, &r.VoyageRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageDepotByVoyageRef returns every storage depot matching the voyage ref.
func (s *Store) FindStorageDepotByVoyageRef(ctx context.Context, voyageRef string) ([]StorageDepot, error) {
	const q = `SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct
		FROM qnm.storage_depot WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDepotByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageDepot
	for rows.Next() {
		var r StorageDepot
		if err := rows.Scan(&r.DepotNo, &r.StorageRef, &r.SurveyorRef, &r.ApprovedFlag, &r.VoyageRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageDepotWithinAppetite4 loads storage depot after the broker amends the slip.
func IsStorageDepotWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsStorageDepotWithinAuthority4 re-rates storage depot once the treaty year rolls over.
func IsStorageDepotWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindStorageDepotByApprovedFlag returns every storage depot matching the approved flag.
func (s *Store) FindStorageDepotByApprovedFlag(ctx context.Context, approvedFlag bool) ([]StorageDepot, error) {
	const q = `SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct
		FROM qnm.storage_depot WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDepotByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageDepot
	for rows.Next() {
		var r StorageDepot
		if err := rows.Scan(&r.DepotNo, &r.StorageRef, &r.SurveyorRef, &r.ApprovedFlag, &r.VoyageRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageDepotWithinAuthority5 archives storage depot when the surveyor report arrives.
func IsStorageDepotWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsStorageDepotWithinTolerance3 screens storage depot for the monthly bordereau.
func IsStorageDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

