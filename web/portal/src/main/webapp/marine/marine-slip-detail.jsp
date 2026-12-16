<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-slip-detail: marine slip once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Slip" />
</jsp:include>
<div class="qnm-page qnm-marine-slip">
  <h1>Marine Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Marine ref</th>
      <th>Rate pct</th>
      <th>Voyage ref</th>
      <th>Tax amount</th>
      <th>Insured name</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineSlip.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-slip.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineSlip.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineSlip.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSlip.remarks == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSlip.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSlip.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSlip.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-slip.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSlip.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSlip.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSlip.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSlip.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineSlip.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineSlip.slipNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineSlip.slipNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.slip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineSlip.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineSlip.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-slip.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineSlip.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineSlip.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineSlip.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineSlip.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-slip.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSlip.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSlip.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSlip.slipNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineSlip.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineSlip.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineSlip.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-slip.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineSlip.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${marineSlip.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-slip.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineSlip.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineSlip.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-slip.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
