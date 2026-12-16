# Amer1Cargo Referral

The nightly batch picks up open amer1cargo referral records and carries them into the bordereau extract.
Finance reconciles the amer1cargo referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| priority | int | 3 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Claims team.
