# Emea Liability Audit

Finance reconciles the emea liability audit totals against the ledger at the end of each period.
The nightly batch picks up open emea liability audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
