# Baltic1Project Certificate

Every change to a baltic1project certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1project certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 10 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.
