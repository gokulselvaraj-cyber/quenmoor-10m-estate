# Gulf Inland Voyage

The nightly batch picks up open gulf inland voyage records and carries them into the bordereau extract.
Every change to a gulf inland voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Reinsurance team.
