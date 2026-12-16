// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancestatement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac reinsurance statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceStatementByStatementNo returns every apac reinsurance statement matching the statement no.
func (s *Store) FindApacReinsuranceStatementByStatementNo(ctx context.Context, statementNo string) ([]ApacReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, settlement_date, approved_flag, contact_email, effective_date
		FROM qnm.apac_reinsurance_statement WHERE statement_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceStatement
	for rows.Next() {
		var r ApacReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.ContactEmail, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceStatementByCreatedBy returns every apac reinsurance statement matching the created by.
func (s *Store) FindApacReinsuranceStatementByCreatedBy(ctx context.Context, createdBy string) ([]ApacReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, settlement_date, approved_flag, contact_email, effective_date
		FROM qnm.apac_reinsurance_statement WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceStatementByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceStatement
	for rows.Next() {
		var r ApacReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.ContactEmail, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

