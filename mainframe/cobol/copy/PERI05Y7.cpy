      * ==================================================================
      * COPYBOOK : PERI05Y7 - APAC1INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI05Y7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(12).
           05  PERI-SURVEYOR-REF          PIC X(12).
           05  PERI-CREATED-TS            PIC X(26).
           05  PERI-APPROVED-FLAG         PIC X.
           05  PERI-LIEN-FLAG             PIC X.
           05  PERI-VOYAGE-REF            PIC X(16).
           05  PERI-CONTACT-EMAIL         PIC X(80).
           05  PERI-VESSEL-NAME           PIC X(40).
           05  PERI-FILLER          PIC X(23).
