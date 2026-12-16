      * ==================================================================
      * COPYBOOK : ADJL01VQ - AMER LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL01VQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(10).
           05  ADJL-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJL-APPROVED-FLAG         PIC X.
           05  ADJL-BROKER-REF            PIC X(14).
           05  ADJL-LIEN-FLAG             PIC X.
           05  ADJL-COUNTRY-CODE          PIC X(2).
           05  ADJL-PORT-OF-LOADING       PIC X(5).
           05  ADJL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJL-LINE-COUNT            PIC S9(9) COMP.
           05  ADJL-FILLER          PIC X(30).
