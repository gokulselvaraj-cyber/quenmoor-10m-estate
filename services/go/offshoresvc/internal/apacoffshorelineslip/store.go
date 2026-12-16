// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreLineslipByLineslipNo returns every apac offshore lineslip matching the lineslip no.
func (s *Store) FindApacOffshoreLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]ApacOffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, lien_flag, container_count, updated_ts, priority
		FROM qnm.apac_offshore_lineslip WHERE lineslip_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreLineslip
	for rows.Next() {
		var r ApacOffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.LienFlag, &r.ContainerCount, &r.UpdatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreLineslipByVoyageRef returns every apac offshore lineslip matching the voyage ref.
func (s *Store) FindApacOffshoreLineslipByVoyageRef(ctx context.Context, voyageRef string) ([]ApacOffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, lien_flag, container_count, updated_ts, priority
		FROM qnm.apac_offshore_lineslip WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreLineslipByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreLineslip
	for rows.Next() {
		var r ApacOffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.LienFlag, &r.ContainerCount, &r.UpdatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreLineslipWithinAuthority loads apac offshore lineslip when the vessel changes flag.
func IsApacOffshoreLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacOffshoreLineslipWithinAuthority2 reconciles apac offshore lineslip for the monthly bordereau.
func IsApacOffshoreLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreLineslipWithinLimit3 allocates apac offshore lineslip for sanction screening.
func IsApacOffshoreLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreLineslipWithinAuthority3 recalculates apac offshore lineslip before it reaches the ledger.
func IsApacOffshoreLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreLineslipWithinLimit4 reports on apac offshore lineslip once the treaty year rolls over.
func IsApacOffshoreLineslipWithinLimit4(amount float64, ceiling float64) bool {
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

