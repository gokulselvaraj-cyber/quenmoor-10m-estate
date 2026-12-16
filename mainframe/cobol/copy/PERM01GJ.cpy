      * ==================================================================
      * COPYBOOK : PERM01GJ - APAC MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM01GJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(16).
           05  PERM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERM-REMARKS               PIC X(120).
           05  PERM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERM-CONTACT-EMAIL         PIC X(80).
           05  PERM-CREATED-TS            PIC X(26).
           05  PERM-CURRENCY-CODE         PIC X(3).
           05  PERM-BROKER-REF            PIC X(14).
           05  PERM-FILLER          PIC X(35).
