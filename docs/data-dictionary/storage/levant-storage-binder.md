# Levant Storage Binder

The nightly batch picks up open levant storage binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant storage binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| country code | code | 2 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
