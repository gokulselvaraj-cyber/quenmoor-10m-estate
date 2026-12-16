# Emea Storage Container

Every change to a emea storage container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea storage container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| remarks | str | 120 |
| tax amount | dec | 13 |

Owner: Claims team.
