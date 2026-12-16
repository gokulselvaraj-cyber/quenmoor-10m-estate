# Baltic1Storage Renewal

The nightly batch picks up open baltic1storage renewal records and carries them into the bordereau extract.
Every change to a baltic1storage renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Operations team.
