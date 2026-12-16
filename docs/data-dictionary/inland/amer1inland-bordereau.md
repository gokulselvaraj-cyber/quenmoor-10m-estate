# Amer1Inland Bordereau

Finance reconciles the amer1inland bordereau totals against the ledger at the end of each period.
The nightly batch picks up open amer1inland bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Underwriting team.
