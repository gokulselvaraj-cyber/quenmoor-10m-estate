// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac broker lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerLineslipByLineslipNo returns every apac broker lineslip matching the lineslip no.
func (s *Store) FindApacBrokerLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]ApacBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, cancelled_flag, insured_name, approved_flag, effective_date
		FROM qnm.apac_broker_lineslip WHERE lineslip_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerLineslip
	for rows.Next() {
		var r ApacBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.CancelledFlag, &r.InsuredName, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerLineslipByApprovedFlag returns every apac broker lineslip matching the approved flag.
func (s *Store) FindApacBrokerLineslipByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, cancelled_flag, insured_name, approved_flag, effective_date
		FROM qnm.apac_broker_lineslip WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerLineslipByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerLineslip
	for rows.Next() {
		var r ApacBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.CancelledFlag, &r.InsuredName, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerLineslipByLineCount returns every apac broker lineslip matching the line count.
func (s *Store) FindApacBrokerLineslipByLineCount(ctx context.Context, lineCount int) ([]ApacBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, cancelled_flag, insured_name, approved_flag, effective_date
		FROM qnm.apac_broker_lineslip WHERE line_count = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerLineslipByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerLineslip
	for rows.Next() {
		var r ApacBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.CancelledFlag, &r.InsuredName, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerLineslipWithinAuthority3 validates apac broker lineslip for the monthly bordereau.
func IsApacBrokerLineslipWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacBrokerLineslipByInsuredName returns every apac broker lineslip matching the insured name.
func (s *Store) FindApacBrokerLineslipByInsuredName(ctx context.Context, insuredName string) ([]ApacBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, cancelled_flag, insured_name, approved_flag, effective_date
		FROM qnm.apac_broker_lineslip WHERE insured_name = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerLineslipByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerLineslip
	for rows.Next() {
		var r ApacBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.CancelledFlag, &r.InsuredName, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerLineslipByEffectiveDate returns every apac broker lineslip matching the effective date.
func (s *Store) FindApacBrokerLineslipByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, cancelled_flag, insured_name, approved_flag, effective_date
		FROM qnm.apac_broker_lineslip WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerLineslipByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerLineslip
	for rows.Next() {
		var r ApacBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.CancelledFlag, &r.InsuredName, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

