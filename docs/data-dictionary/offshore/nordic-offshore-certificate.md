# Nordic Offshore Certificate

Every change to a nordic offshore certificate is written to the audit table with the user id and a timestamp.
The nordic offshore certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
