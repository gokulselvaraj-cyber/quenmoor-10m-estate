      * ==================================================================
      * COPYBOOK : PERM04SJ - LEVANT MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM04SJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(10).
           05  PERM-LIEN-FLAG             PIC X.
           05  PERM-LINE-COUNT            PIC S9(9) COMP.
           05  PERM-TREATY-REF            PIC X(12).
           05  PERM-VESSEL-NAME           PIC X(40).
           05  PERM-VOYAGE-REF            PIC X(16).
           05  PERM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERM-FILLER          PIC X(35).
