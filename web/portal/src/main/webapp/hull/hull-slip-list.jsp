<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-slip-list: hull slip for the monthly bordereau --%>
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
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullSlip.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${hullSlip.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullSlip.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSlip.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(hullSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${hullSlip.slipNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.slipNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSlip.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSlip.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullSlip.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${hullSlip.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSlip.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullSlip.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-slip.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${hullSlip.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-slip.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(hullSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${hullSlip.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-slip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSlip.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(hullSlip.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullSlip.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSlip.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSlip.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSlip.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSlip.quantity}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
