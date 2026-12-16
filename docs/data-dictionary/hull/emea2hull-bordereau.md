# Emea2Hull Bordereau

The nightly batch picks up open emea2hull bordereau records and carries them into the bordereau extract.
Finance reconciles the emea2hull bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| priority | int | 3 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Reinsurance team.
