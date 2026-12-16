# Apac1Hull Ledger

The nightly batch picks up open apac1hull ledger records and carries them into the bordereau extract.
The nightly batch picks up open apac1hull ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| expiry date | date | 8 |
| container count | int | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
