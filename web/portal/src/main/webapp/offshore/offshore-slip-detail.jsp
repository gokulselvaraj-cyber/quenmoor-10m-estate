<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-slip-detail: offshore slip for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Slip" />
</jsp:include>
<div class="qnm-page qnm-offshore-slip">
  <h1>Offshore Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Offshore ref</th>
      <th>Sum insured</th>
      <th>Line count</th>
      <th>Settlement date</th>
      <th>Vessel name</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreSlip.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-slip.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSlip.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSlip.containerCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSlip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSlip.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-slip.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(offshoreSlip.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreSlip.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreSlip.vesselName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSlip.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreSlip.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreSlip.reserveAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSlip.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSlip.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSlip.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-slip.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSlip.offshoreRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSlip.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSlip.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-slip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSlip.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSlip.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSlip.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(offshoreSlip.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${offshoreSlip.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-slip.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
