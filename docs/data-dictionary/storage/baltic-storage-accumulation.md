# Baltic Storage Accumulation

Every change to a baltic storage accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
