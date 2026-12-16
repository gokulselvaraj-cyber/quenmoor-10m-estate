# Amer1Liability Accumulation

Underwriting authority limits apply to the amer1liability accumulation; amounts above the limit go to a referral queue.
Every change to a amer1liability accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| container count | int | 5 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Reinsurance team.
