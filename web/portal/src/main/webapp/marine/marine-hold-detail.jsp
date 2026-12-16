<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-hold-detail: marine hold ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Hold" />
</jsp:include>
<div class="qnm-page qnm-marine-hold">
  <h1>Marine Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Marine ref</th>
      <th>Peril code</th>
      <th>Surveyor ref</th>
      <th>Cancelled flag</th>
      <th>Port of discharge</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineHold.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-hold.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineHold.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineHold.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineHold.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-hold.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineHold.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineHold.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineHold.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineHold.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineHold.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-hold.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineHold.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-hold.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
