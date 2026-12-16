# Nordic1Hull Certificate

The nightly batch picks up open nordic1hull certificate records and carries them into the bordereau extract.
Every change to a nordic1hull certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Reinsurance team.
