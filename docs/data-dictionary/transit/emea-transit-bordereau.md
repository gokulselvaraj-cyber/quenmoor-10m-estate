# Emea Transit Bordereau

Finance reconciles the emea transit bordereau totals against the ledger at the end of each period.
The nightly batch picks up open emea transit bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Claims team.
