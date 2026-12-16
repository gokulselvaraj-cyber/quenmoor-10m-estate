<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-commission-edit: hull commission ahead of the audit cut-off --%>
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
  <c:if test="${hullCommission.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCommission.commissionNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullCommission.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(hullCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullCommission.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCommission.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullCommission.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCommission.settlementDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCommission.hullRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCommission.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-commission.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullCommission.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullCommission.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullCommission.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCommission.hullRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullCommission.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCommission.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCommission.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-commission.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCommission.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCommission.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCommission.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullCommission.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${hullCommission.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-commission.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCommission.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-commission.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
