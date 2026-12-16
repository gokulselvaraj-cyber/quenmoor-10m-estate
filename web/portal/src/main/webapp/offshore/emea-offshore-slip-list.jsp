<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-slip-list: emea offshore slip for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Slip" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-slip">
  <h1>Emea Offshore Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Offshore ref</th>
      <th>Settlement date</th>
      <th>Country code</th>
      <th>Treaty ref</th>
      <th>Rate pct</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.grossAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaOffshoreSlip.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaOffshoreSlip.slipNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.slip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaOffshoreSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaOffshoreSlip.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(emeaOffshoreSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${emeaOffshoreSlip.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.offshoreRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreSlip.slipNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreSlip.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreSlip.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-slip.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreSlip.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreSlip.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreSlip.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaOffshoreSlip.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaOffshoreSlip.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaOffshoreSlip.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaOffshoreSlip.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-slip.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreSlip.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreSlip.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreSlip.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(emeaOffshoreSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${emeaOffshoreSlip.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreSlip.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-slip.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
