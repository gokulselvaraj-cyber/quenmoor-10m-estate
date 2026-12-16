# Apac Broker Slip

Finance reconciles the apac broker slip totals against the ledger at the end of each period.
The nightly batch picks up open apac broker slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Underwriting team.
