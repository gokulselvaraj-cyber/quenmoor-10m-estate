# Emea1Fleet Ledger

Underwriting authority limits apply to the emea1fleet ledger; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1fleet ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Operations team.
