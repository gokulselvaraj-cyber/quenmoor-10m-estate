// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageStatementByStatementNo returns every emea storage statement matching the statement no.
func (s *Store) FindEmeaStorageStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaStorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, created_by, priority, cancelled_flag, line_count
		FROM qnm.emea_storage_statement WHERE statement_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageStatement
	for rows.Next() {
		var r EmeaStorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.CreatedBy, &r.Priority, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageStatementWithinTolerance6 enriches emea storage statement after the broker amends the slip.
func IsEmeaStorageStatementWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindEmeaStorageStatementByPriority returns every emea storage statement matching the priority.
func (s *Store) FindEmeaStorageStatementByPriority(ctx context.Context, priority int) ([]EmeaStorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, created_by, priority, cancelled_flag, line_count
		FROM qnm.emea_storage_statement WHERE priority = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageStatementByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageStatement
	for rows.Next() {
		var r EmeaStorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.CreatedBy, &r.Priority, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageStatementWithinAuthority3 loads emea storage statement when the surveyor report arrives.
func IsEmeaStorageStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageStatementByStatusCode returns every emea storage statement matching the status code.
func (s *Store) FindEmeaStorageStatementByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, created_by, priority, cancelled_flag, line_count
		FROM qnm.emea_storage_statement WHERE status_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageStatementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageStatement
	for rows.Next() {
		var r EmeaStorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.CreatedBy, &r.Priority, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageStatementByStorageRef returns every emea storage statement matching the storage ref.
func (s *Store) FindEmeaStorageStatementByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, created_by, priority, cancelled_flag, line_count
		FROM qnm.emea_storage_statement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageStatementByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageStatement
	for rows.Next() {
		var r EmeaStorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.CreatedBy, &r.Priority, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageStatementWithinAppetite2 extracts emea storage statement once the treaty year rolls over.
func IsEmeaStorageStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageStatementByStatusCode2 returns every emea storage statement matching the status code.
func (s *Store) FindEmeaStorageStatementByStatusCode2(ctx context.Context, statusCode string) ([]EmeaStorageStatement, error) {
	const q = `SELECT statement_no, storage_ref, created_by, priority, cancelled_flag, line_count
		FROM qnm.emea_storage_statement WHERE status_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageStatementByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageStatement
	for rows.Next() {
		var r EmeaStorageStatement
		if err := rows.Scan(&r.StatementNo, &r.StorageRef, &r.CreatedBy, &r.Priority, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageStatementWithinLimit2 archives emea storage statement so finance can reconcile.
func IsEmeaStorageStatementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

