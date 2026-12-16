<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-surveyor-summary: cargo surveyor when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Surveyor" />
</jsp:include>
<div class="qnm-page qnm-cargo-surveyor">
  <h1>Cargo Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Cargo ref</th>
      <th>Treaty ref</th>
      <th>Currency code</th>
      <th>Insured name</th>
      <th>Net amount</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoSurveyor.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-surveyor.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSurveyor.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSurveyor.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-surveyor.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSurveyor.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSurveyor.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoSurveyor.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoSurveyor.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoSurveyor.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoSurveyor.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoSurveyor.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoSurveyor.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${cargoSurveyor.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoSurveyor.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSurveyor.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoSurveyor.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSurveyor.surveyorNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSurveyor.cargoRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSurveyor.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoSurveyor.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoSurveyor.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSurveyor.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoSurveyor.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoSurveyor.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${cargoSurveyor.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-surveyor.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoSurveyor.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoSurveyor.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoSurveyor.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoSurveyor.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoSurveyor.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(cargoSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoSurveyor.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSurveyor.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-surveyor.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSurveyor.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSurveyor.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoSurveyor.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
