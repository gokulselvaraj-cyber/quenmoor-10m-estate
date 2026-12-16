# Emea Inland Hold

The nightly batch picks up open emea inland hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea inland hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 10 |
| expiry date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Underwriting team.
