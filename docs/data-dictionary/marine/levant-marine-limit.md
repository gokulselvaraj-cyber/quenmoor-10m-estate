# Levant Marine Limit

The levant marine limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant marine limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
