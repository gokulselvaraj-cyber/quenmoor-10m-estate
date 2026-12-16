<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-surveyor-summary: hull surveyor before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Surveyor" />
</jsp:include>
<div class="qnm-page qnm-hull-surveyor">
  <h1>Hull Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Hull ref</th>
      <th>Remarks</th>
      <th>Lien flag</th>
      <th>Contact email</th>
      <th>Port of discharge</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullSurveyor.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-surveyor.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullSurveyor.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullSurveyor.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullSurveyor.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-surveyor.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullSurveyor.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSurveyor.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullSurveyor.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSurveyor.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSurveyor.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullSurveyor.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSurveyor.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSurveyor.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullSurveyor.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullSurveyor.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSurveyor.expiryDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSurveyor.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullSurveyor.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${hullSurveyor.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSurveyor.hullRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullSurveyor.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullSurveyor.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
