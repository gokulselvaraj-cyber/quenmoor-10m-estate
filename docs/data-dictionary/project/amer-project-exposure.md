# Amer Project Exposure

The nightly batch picks up open amer project exposure records and carries them into the bordereau extract.
Every change to a amer project exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| status code | code | 3 |
| created by | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
