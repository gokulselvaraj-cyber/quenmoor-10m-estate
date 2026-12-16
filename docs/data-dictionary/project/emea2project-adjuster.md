# Emea2Project Adjuster

The nightly batch picks up open emea2project adjuster records and carries them into the bordereau extract.
Finance reconciles the emea2project adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 10 |
| priority | int | 3 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Reinsurance team.
