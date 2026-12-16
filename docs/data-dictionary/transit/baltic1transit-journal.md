# Baltic1Transit Journal

Finance reconciles the baltic1transit journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| created by | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Underwriting team.
