# Levant Hull Hold

The nightly batch picks up open levant hull hold records and carries them into the bordereau extract.
Finance reconciles the levant hull hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 16 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Operations team.
