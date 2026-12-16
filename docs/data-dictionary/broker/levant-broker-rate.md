# Levant Broker Rate

Underwriting authority limits apply to the levant broker rate; amounts above the limit go to a referral queue.
The nightly batch picks up open levant broker rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
