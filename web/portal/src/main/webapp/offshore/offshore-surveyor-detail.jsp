<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-surveyor-detail: offshore surveyor when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Surveyor" />
</jsp:include>
<div class="qnm-page qnm-offshore-surveyor">
  <h1>Offshore Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Offshore ref</th>
      <th>Line count</th>
      <th>Container count</th>
      <th>Port of discharge</th>
      <th>Created by</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreSurveyor.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-surveyor.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSurveyor.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-surveyor.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSurveyor.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-surveyor.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSurveyor.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSurveyor.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreSurveyor.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${offshoreSurveyor.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreSurveyor.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
