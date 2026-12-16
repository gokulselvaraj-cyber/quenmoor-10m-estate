# Nordic1Transit Accumulation

The nightly batch picks up open nordic1transit accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1transit accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| cargo class | code | 4 |

Owner: Claims team.
