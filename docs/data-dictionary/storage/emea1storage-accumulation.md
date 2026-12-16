# Emea1Storage Accumulation

Underwriting authority limits apply to the emea1storage accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| country code | code | 2 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
