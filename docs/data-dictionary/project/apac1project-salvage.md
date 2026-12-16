# Apac1Project Salvage

The nightly batch picks up open apac1project salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1project salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| port of loading | str | 5 |

Owner: Reinsurance team.
