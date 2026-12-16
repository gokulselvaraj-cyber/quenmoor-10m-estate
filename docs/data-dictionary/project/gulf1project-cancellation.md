# Gulf1Project Cancellation

The nightly batch picks up open gulf1project cancellation records and carries them into the bordereau extract.
Every change to a gulf1project cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
