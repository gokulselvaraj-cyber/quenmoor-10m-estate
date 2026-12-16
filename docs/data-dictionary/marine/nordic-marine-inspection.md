# Nordic Marine Inspection

The nightly batch picks up open nordic marine inspection records and carries them into the bordereau extract.
Every change to a nordic marine inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Operations team.
