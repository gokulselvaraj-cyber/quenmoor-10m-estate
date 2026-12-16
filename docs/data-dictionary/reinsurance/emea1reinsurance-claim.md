# Emea1Reinsurance Claim

Every change to a emea1reinsurance claim is written to the audit table with the user id and a timestamp.
The emea1reinsurance claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
