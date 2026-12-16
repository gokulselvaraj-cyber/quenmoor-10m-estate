# Amer1Fleet Surveyor

The nightly batch picks up open amer1fleet surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1fleet surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Finance team.
