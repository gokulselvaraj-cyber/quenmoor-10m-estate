      * ==================================================================
      * COPYBOOK : VOYM04JO - LEVANT MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM04JO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(16).
           05  VOYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYM-VOYAGE-REF            PIC X(16).
           05  VOYM-VESSEL-NAME           PIC X(40).
           05  VOYM-REMARKS               PIC X(120).
           05  VOYM-APPROVED-FLAG         PIC X.
           05  VOYM-LIEN-FLAG             PIC X.
           05  VOYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-CONTACT-EMAIL         PIC X(80).
           05  VOYM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYM-COUNTRY-CODE          PIC X(2).
           05  VOYM-FILLER          PIC X(28).
