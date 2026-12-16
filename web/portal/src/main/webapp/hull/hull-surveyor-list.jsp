<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-surveyor-list: hull surveyor ahead of the audit cut-off --%>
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
  <c:choose>
    <c:when test="${hullSurveyor.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSurveyor.surveyorNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSurveyor.surveyorNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSurveyor.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSurveyor.remarks == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${hullSurveyor.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-surveyor.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullSurveyor.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullSurveyor.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullSurveyor.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${hullSurveyor.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullSurveyor.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullSurveyor.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSurveyor.hullRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSurveyor.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSurveyor.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-surveyor.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullSurveyor.surveyorNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
