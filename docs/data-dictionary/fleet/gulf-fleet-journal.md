# Gulf Fleet Journal

The gulf fleet journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf fleet journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| quantity | int | 9 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Underwriting team.
