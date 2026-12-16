# Emea1Inland Renewal

The nightly batch picks up open emea1inland renewal records and carries them into the bordereau extract.
Every change to a emea1inland renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Claims team.
