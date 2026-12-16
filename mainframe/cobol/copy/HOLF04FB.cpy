      * ==================================================================
      * COPYBOOK : HOLF04FB - BALTIC FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF04FB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(12).
           05  HOLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLF-VESSEL-NAME           PIC X(40).
           05  HOLF-BROKER-REF            PIC X(14).
           05  HOLF-CREATED-BY            PIC X(12).
           05  HOLF-CURRENCY-CODE         PIC X(3).
           05  HOLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLF-TREATY-REF            PIC X(12).
           05  HOLF-QUANTITY              PIC S9(9) COMP.
           05  HOLF-APPROVED-FLAG         PIC X.
           05  HOLF-COUNTRY-CODE          PIC X(2).
           05  HOLF-LIEN-FLAG             PIC X.
           05  HOLF-FILLER          PIC X(39).
