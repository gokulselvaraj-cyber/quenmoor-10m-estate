# Storage Port

The nightly batch picks up open storage port records and carries them into the bordereau extract.
Every change to a storage port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
