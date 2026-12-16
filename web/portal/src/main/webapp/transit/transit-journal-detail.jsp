<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-journal-detail: transit journal when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Journal" />
</jsp:include>
<div class="qnm-page qnm-transit-journal">
  <h1>Transit Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Transit ref</th>
      <th>Settlement date</th>
      <th>Insured name</th>
      <th>Remarks</th>
      <th>Created ts</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitJournal.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-journal.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitJournal.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitJournal.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitJournal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitJournal.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${transitJournal.surveyorRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitJournal.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitJournal.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-journal.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitJournal.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-journal.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitJournal.journalNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-journal.journal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitJournal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${transitJournal.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-journal.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${transitJournal.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-journal.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitJournal.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitJournal.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitJournal.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${transitJournal.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-journal.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitJournal.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-journal.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitJournal.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-journal.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitJournal.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitJournal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
