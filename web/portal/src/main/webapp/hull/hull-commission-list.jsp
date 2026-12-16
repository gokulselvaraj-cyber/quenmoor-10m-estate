<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-commission-list: hull commission ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Commission" />
</jsp:include>
<div class="qnm-page qnm-hull-commission">
  <h1>Hull Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Hull ref</th>
      <th>Lien flag</th>
      <th>Container count</th>
      <th>Line count</th>
      <th>Sum insured</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullCommission.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCommission.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-commission.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCommission.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCommission.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCommission.statusCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullCommission.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullCommission.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.commissionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCommission.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
