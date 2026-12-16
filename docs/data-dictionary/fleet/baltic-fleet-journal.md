# Baltic Fleet Journal

The nightly batch picks up open baltic fleet journal records and carries them into the bordereau extract.
Every change to a baltic fleet journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 10 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| effective date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
