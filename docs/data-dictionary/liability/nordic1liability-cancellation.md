# Nordic1Liability Cancellation

The nightly batch picks up open nordic1liability cancellation records and carries them into the bordereau extract.
Every change to a nordic1liability cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| container count | int | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
