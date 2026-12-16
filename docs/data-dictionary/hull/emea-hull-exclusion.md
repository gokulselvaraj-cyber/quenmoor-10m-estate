# Emea Hull Exclusion

The nightly batch picks up open emea hull exclusion records and carries them into the bordereau extract.
Finance reconciles the emea hull exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
