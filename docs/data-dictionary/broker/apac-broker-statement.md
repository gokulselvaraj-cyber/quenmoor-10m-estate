# Apac Broker Statement

Underwriting authority limits apply to the apac broker statement; amounts above the limit go to a referral queue.
The nightly batch picks up open apac broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 16 |
| voyage ref | str | 16 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Finance team.
