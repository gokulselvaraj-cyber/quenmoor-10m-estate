# Nordic1Inland Hold

Every change to a nordic1inland hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1inland hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Finance team.
