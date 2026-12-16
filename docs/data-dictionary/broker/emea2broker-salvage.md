# Emea2Broker Salvage

The nightly batch picks up open emea2broker salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2broker salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Reinsurance team.
