# Amer Broker Journal

Underwriting authority limits apply to the amer broker journal; amounts above the limit go to a referral queue.
The nightly batch picks up open amer broker journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Claims team.
