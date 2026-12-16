# Baltic1Hull Renewal

The nightly batch picks up open baltic1hull renewal records and carries them into the bordereau extract.
Every change to a baltic1hull renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Claims team.
