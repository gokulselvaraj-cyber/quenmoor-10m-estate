# Apac Inland Rate

The nightly batch picks up open apac inland rate records and carries them into the bordereau extract.
Finance reconciles the apac inland rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
