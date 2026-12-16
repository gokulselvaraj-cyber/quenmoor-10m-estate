# Levant Inland Excess

Every change to a levant inland excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant inland excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
