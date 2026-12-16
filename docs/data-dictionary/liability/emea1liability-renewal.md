# Emea1Liability Renewal

Finance reconciles the emea1liability renewal totals against the ledger at the end of each period.
The nightly batch picks up open emea1liability renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| container count | int | 5 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
