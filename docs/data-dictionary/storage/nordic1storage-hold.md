# Nordic1Storage Hold

Every change to a nordic1storage hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1storage hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
