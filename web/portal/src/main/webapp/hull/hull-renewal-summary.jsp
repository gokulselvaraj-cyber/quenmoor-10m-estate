<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-renewal-summary: hull renewal ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Renewal" />
</jsp:include>
<div class="qnm-page qnm-hull-renewal">
  <h1>Hull Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Hull ref</th>
      <th>Net amount</th>
      <th>Priority</th>
      <th>Insured name</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullRenewal.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-renewal.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullRenewal.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRenewal.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.renewalNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullRenewal.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${hullRenewal.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullRenewal.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRenewal.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-renewal.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-renewal.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullRenewal.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(hullRenewal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRenewal.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullRenewal.renewalNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.renewalNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRenewal.settlementDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.renewalNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-renewal.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullRenewal.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(hullRenewal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRenewal.netAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullRenewal.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullRenewal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRenewal.insuredName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRenewal.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRenewal.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullRenewal.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-renewal.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
