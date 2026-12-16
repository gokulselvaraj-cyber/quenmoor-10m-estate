# Gulf1Liability Condition

The nightly batch picks up open gulf1liability condition records and carries them into the bordereau extract.
Every change to a gulf1liability condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
