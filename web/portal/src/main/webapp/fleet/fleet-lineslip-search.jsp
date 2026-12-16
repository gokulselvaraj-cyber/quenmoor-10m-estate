<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-lineslip-search: fleet lineslip for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Lineslip" />
</jsp:include>
<div class="qnm-page qnm-fleet-lineslip">
  <h1>Fleet Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Fleet ref</th>
      <th>Voyage ref</th>
      <th>Vessel name</th>
      <th>Updated ts</th>
      <th>Created by</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetLineslip.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-lineslip.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetLineslip.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetLineslip.lineslipNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetLineslip.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLineslip.lineslipNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLineslip.lineslipNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetLineslip.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetLineslip.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-lineslip.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-lineslip.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-lineslip.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-lineslip.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-lineslip.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetLineslip.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${fleetLineslip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-lineslip.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-lineslip.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-lineslip.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLineslip.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-lineslip.quantity.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
