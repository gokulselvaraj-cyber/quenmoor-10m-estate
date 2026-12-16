<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-excess-detail: marine excess when the vessel changes flag --%>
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
  <c:if test="${marineExcess.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineExcess.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExcess.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExcess.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExcess.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-excess.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExcess.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExcess.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExcess.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExcess.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineExcess.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineExcess.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-excess.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineExcess.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineExcess.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineExcess.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineExcess.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-excess.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineExcess.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineExcess.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(marineExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:if test="${marineExcess.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-excess.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineExcess.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExcess.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExcess.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExcess.excessNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-excess.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineExcess.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-excess.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(marineExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExcess.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExcess.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
