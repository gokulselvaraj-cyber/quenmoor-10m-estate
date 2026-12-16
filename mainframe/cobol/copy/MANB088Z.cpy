      * ==================================================================
      * COPYBOOK : MANB088Z - GULF1BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB088Z.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(12).
           05  MANB-PRIORITY              PIC S9(9) COMP.
           05  MANB-VOYAGE-REF            PIC X(16).
           05  MANB-PERIL-CODE            PIC X(4).
           05  MANB-CONTACT-EMAIL         PIC X(80).
           05  MANB-COUNTRY-CODE          PIC X(2).
           05  MANB-APPROVED-FLAG         PIC X.
           05  MANB-SURVEYOR-REF          PIC X(12).
           05  MANB-FILLER          PIC X(27).
