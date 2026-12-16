# Emea Hull Hold

The nightly batch picks up open emea hull hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea hull hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| net amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
