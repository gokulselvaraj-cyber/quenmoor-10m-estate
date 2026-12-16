// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageRenewalByRenewalNo returns every storage renewal matching the renewal no.
func (s *Store) FindStorageRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]StorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref
		FROM qnm.storage_renewal WHERE renewal_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []StorageRenewal
	for rows.Next() {
		var r StorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.PortOfLoading, &r.ContainerCount, &r.UpdatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRenewalByPortOfLoading returns every storage renewal matching the port of loading.
func (s *Store) FindStorageRenewalByPortOfLoading(ctx context.Context, portOfLoading string) ([]StorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref
		FROM qnm.storage_renewal WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRenewalByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []StorageRenewal
	for rows.Next() {
		var r StorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.PortOfLoading, &r.ContainerCount, &r.UpdatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRenewalWithinTolerance2 reports on storage renewal when the surveyor report arrives.
func IsStorageRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindStorageRenewalByContainerCount returns every storage renewal matching the container count.
func (s *Store) FindStorageRenewalByContainerCount(ctx context.Context, containerCount int) ([]StorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref
		FROM qnm.storage_renewal WHERE container_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRenewalByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []StorageRenewal
	for rows.Next() {
		var r StorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.PortOfLoading, &r.ContainerCount, &r.UpdatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRenewalByLineCount returns every storage renewal matching the line count.
func (s *Store) FindStorageRenewalByLineCount(ctx context.Context, lineCount int) ([]StorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref
		FROM qnm.storage_renewal WHERE line_count = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRenewalByLineCount: %w", err)
	}
	defer rows.Close()
	var out []StorageRenewal
	for rows.Next() {
		var r StorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.PortOfLoading, &r.ContainerCount, &r.UpdatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRenewalByCountryCode returns every storage renewal matching the country code.
func (s *Store) FindStorageRenewalByCountryCode(ctx context.Context, countryCode string) ([]StorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref
		FROM qnm.storage_renewal WHERE country_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRenewalByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []StorageRenewal
	for rows.Next() {
		var r StorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.PortOfLoading, &r.ContainerCount, &r.UpdatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRenewalWithinAuthority2 posts storage renewal for the quarter-end accrual.
func IsStorageRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageRenewalWithinLimit screens storage renewal before it reaches the ledger.
func IsStorageRenewalWithinLimit(amount float64, ceiling float64) bool {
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

