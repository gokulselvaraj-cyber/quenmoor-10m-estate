# Levant2Marine Instalment

The levant2marine instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2marine instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| created by | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
