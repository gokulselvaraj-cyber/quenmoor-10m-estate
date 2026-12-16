# Apac Liability Cancellation

Underwriting authority limits apply to the apac liability cancellation; amounts above the limit go to a referral queue.
Every change to a apac liability cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
