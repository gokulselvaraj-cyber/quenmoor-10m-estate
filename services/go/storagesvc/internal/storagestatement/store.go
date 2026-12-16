// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageStatementByStatementNo returns every storage statement matching the statement no.
func (s *Store) FindStorageStatementByStatementNo(ctx context.Context, statementNo string) ([]StorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name
		FROM qnm.storage_statement WHERE statement_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []StorageStatement
	for rows.Next() {
		var r StorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.UpdatedTs, &r.SettlementDate, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageStatementWithinLimit4 approves storage statement for the quarter-end accrual.
func IsStorageStatementWithinLimit4(amount float64, ceiling float64) bool {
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

// FindStorageStatementByStorageRef returns every storage statement matching the storage ref.
func (s *Store) FindStorageStatementByStorageRef(ctx context.Context, storageRef string) ([]StorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name
		FROM qnm.storage_statement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageStatementByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageStatement
	for rows.Next() {
		var r StorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.UpdatedTs, &r.SettlementDate, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageStatementWithinAppetite re-rates storage statement when the vessel changes flag.
func IsStorageStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// FindStorageStatementByVoyageRef returns every storage statement matching the voyage ref.
func (s *Store) FindStorageStatementByVoyageRef(ctx context.Context, voyageRef string) ([]StorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name
		FROM qnm.storage_statement WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageStatementByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageStatement
	for rows.Next() {
		var r StorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.UpdatedTs, &r.SettlementDate, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageStatementWithinAppetite2 re-rates storage statement when the surveyor report arrives.
func IsStorageStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinAuthority enriches storage statement for the monthly bordereau.
func IsStorageStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// FindStorageStatementByVesselName returns every storage statement matching the vessel name.
func (s *Store) FindStorageStatementByVesselName(ctx context.Context, vesselName string) ([]StorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name
		FROM qnm.storage_statement WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindStorageStatementByVesselName: %w", err)
	}
	defer rows.Close()
	var out []StorageStatement
	for rows.Next() {
		var r StorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.UpdatedTs, &r.SettlementDate, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

