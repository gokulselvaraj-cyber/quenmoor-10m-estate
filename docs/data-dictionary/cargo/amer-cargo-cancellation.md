# Amer Cargo Cancellation

Underwriting authority limits apply to the amer cargo cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer cargo cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
