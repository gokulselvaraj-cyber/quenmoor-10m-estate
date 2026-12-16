# Emea1Broker Hold

The nightly batch picks up open emea1broker hold records and carries them into the bordereau extract.
The emea1broker hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| status code | code | 3 |
| expiry date | date | 8 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.
