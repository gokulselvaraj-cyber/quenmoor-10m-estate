      * ==================================================================
      * COPYBOOK : PERM020J - AMER MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM020J.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(12).
           05  PERM-VESSEL-NAME           PIC X(40).
           05  PERM-INSURED-NAME          PIC X(60).
           05  PERM-COUNTRY-CODE          PIC X(2).
           05  PERM-CONTACT-EMAIL         PIC X(80).
           05  PERM-LIEN-FLAG             PIC X.
           05  PERM-PERIL-CODE            PIC X(4).
           05  PERM-APPROVED-FLAG         PIC X.
           05  PERM-FILLER          PIC X(35).
