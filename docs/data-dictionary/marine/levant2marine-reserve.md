# Levant2Marine Reserve

The nightly batch picks up open levant2marine reserve records and carries them into the bordereau extract.
Every change to a levant2marine reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Claims team.
