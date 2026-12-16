<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-settlement-summary: storage settlement for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Settlement" />
</jsp:include>
<div class="qnm-page qnm-storage-settlement">
  <h1>Storage Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Storage ref</th>
      <th>Country code</th>
      <th>Line count</th>
      <th>Insured name</th>
      <th>Vessel name</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageSettlement.settlementNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.settlementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSettlement.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-settlement.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSettlement.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSettlement.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSettlement.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSettlement.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-settlement.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
