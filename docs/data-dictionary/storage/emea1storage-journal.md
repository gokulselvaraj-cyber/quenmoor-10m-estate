# Emea1Storage Journal

The nightly batch picks up open emea1storage journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1storage journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Underwriting team.
