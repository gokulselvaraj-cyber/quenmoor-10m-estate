// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageContainerByContainerNo returns every emea storage container matching the container no.
func (s *Store) FindEmeaStorageContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaStorageContainer, error) {
	const q = `SELECT container_no, storage_ref, line_count, approved_flag, lien_flag, priority
		FROM qnm.emea_storage_container WHERE container_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageContainer
	for rows.Next() {
		var r EmeaStorageContainer
		if err := rows.Scan(&r.ContainerNo, &r.StorageRef, &r.LineCount, &r.ApprovedFlag, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageContainerByLineCount returns every emea storage container matching the line count.
func (s *Store) FindEmeaStorageContainerByLineCount(ctx context.Context, lineCount int) ([]EmeaStorageContainer, error) {
	const q = `SELECT container_no, storage_ref, line_count, approved_flag, lien_flag, priority
		FROM qnm.emea_storage_container WHERE line_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageContainerByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageContainer
	for rows.Next() {
		var r EmeaStorageContainer
		if err := rows.Scan(&r.ContainerNo, &r.StorageRef, &r.LineCount, &r.ApprovedFlag, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageContainerWithinLimit2 validates emea storage container for the quarter-end accrual.
func IsEmeaStorageContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageContainerWithinAppetite3 posts emea storage container when the vessel changes flag.
func IsEmeaStorageContainerWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageContainerWithinTolerance3 posts emea storage container for the monthly bordereau.
func IsEmeaStorageContainerWithinTolerance3(amount float64, ceiling float64) bool {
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

