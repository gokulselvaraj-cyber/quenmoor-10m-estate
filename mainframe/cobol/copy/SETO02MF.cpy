      * ==================================================================
      * COPYBOOK : SETO02MF - NORDIC OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO02MF.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(10).
           05  SETO-CREATED-TS            PIC X(26).
           05  SETO-TREATY-REF            PIC X(12).
           05  SETO-CONTACT-EMAIL         PIC X(80).
           05  SETO-CANCELLED-FLAG        PIC X.
           05  SETO-PORT-OF-DISCHARGE     PIC X(5).
           05  SETO-STATUS-CODE           PIC X(3).
           05  SETO-PORT-OF-LOADING       PIC X(5).
           05  SETO-SURVEYOR-REF          PIC X(12).
           05  SETO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETO-QUANTITY              PIC S9(9) COMP.
           05  SETO-FILLER          PIC X(31).
