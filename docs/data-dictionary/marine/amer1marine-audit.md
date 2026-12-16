# Amer1Marine Audit

The nightly batch picks up open amer1marine audit records and carries them into the bordereau extract.
Finance reconciles the amer1marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| peril code | code | 4 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
