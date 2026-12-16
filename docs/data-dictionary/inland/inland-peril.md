# Inland Peril

Underwriting authority limits apply to the inland peril; amounts above the limit go to a referral queue.
The nightly batch picks up open inland peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Operations team.
