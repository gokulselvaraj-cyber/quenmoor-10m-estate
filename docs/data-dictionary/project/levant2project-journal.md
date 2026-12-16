# Levant2Project Journal

The nightly batch picks up open levant2project journal records and carries them into the bordereau extract.
Every change to a levant2project journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
