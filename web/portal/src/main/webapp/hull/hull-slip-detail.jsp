<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-slip-detail: hull slip once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Slip" />
</jsp:include>
<div class="qnm-page qnm-hull-slip">
  <h1>Hull Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Hull ref</th>
      <th>Peril code</th>
      <th>Line count</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullSlip.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullSlip.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${hullSlip.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSlip.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSlip.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSlip.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullSlip.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullSlip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${hullSlip.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSlip.hullRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullSlip.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSlip.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSlip.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSlip.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullSlip.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullSlip.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSlip.ratePct == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullSlip.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullSlip.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
