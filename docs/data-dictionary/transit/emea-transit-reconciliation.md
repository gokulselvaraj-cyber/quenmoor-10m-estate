# Emea Transit Reconciliation

Underwriting authority limits apply to the emea transit reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open emea transit reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| status code | code | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Claims team.
