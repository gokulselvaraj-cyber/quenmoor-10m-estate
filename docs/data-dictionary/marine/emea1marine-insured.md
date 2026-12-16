# Emea1Marine Insured

Every change to a emea1marine insured is written to the audit table with the user id and a timestamp.
The emea1marine insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 12 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| effective date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Underwriting team.
