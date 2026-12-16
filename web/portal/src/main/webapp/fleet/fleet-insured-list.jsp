<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-insured-list: fleet insured when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Insured" />
</jsp:include>
<div class="qnm-page qnm-fleet-insured">
  <h1>Fleet Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Fleet ref</th>
      <th>Created by</th>
      <th>Container count</th>
      <th>Cargo class</th>
      <th>Expiry date</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetInsured.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-insured.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInsured.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetInsured.treatyRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInsured.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-insured.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInsured.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInsured.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-insured.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInsured.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInsured.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetInsured.insuredNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetInsured.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInsured.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-insured.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInsured.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-insured.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetInsured.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(fleetInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:if test="${fleetInsured.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-insured.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetInsured.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetInsured.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetInsured.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetInsured.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-insured.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInsured.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-insured.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInsured.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-insured.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInsured.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-insured.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInsured.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-insured.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInsured.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
