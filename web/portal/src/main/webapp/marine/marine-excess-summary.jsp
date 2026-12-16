<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-excess-summary: marine excess for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Excess" />
</jsp:include>
<div class="qnm-page qnm-marine-excess">
  <h1>Marine Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Settlement date</th>
      <th>Port of discharge</th>
      <th>Vessel name</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineExcess.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${marineExcess.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-excess.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineExcess.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExcess.excessNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExcess.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
