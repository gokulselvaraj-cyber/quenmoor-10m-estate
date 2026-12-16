# Amer Project Certificate

Underwriting authority limits apply to the amer project certificate; amounts above the limit go to a referral queue.
Every change to a amer project certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Reinsurance team.
