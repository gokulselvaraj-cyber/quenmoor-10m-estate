      * ==================================================================
      * COPYBOOK : PERM02KJ - NORDIC MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM02KJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(10).
           05  PERM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERM-QUANTITY              PIC S9(9) COMP.
           05  PERM-BROKER-REF            PIC X(14).
           05  PERM-CONTACT-EMAIL         PIC X(80).
           05  PERM-PORT-OF-DISCHARGE     PIC X(5).
           05  PERM-UPDATED-TS            PIC X(26).
           05  PERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERM-STATUS-CODE           PIC X(3).
           05  PERM-FILLER          PIC X(35).
