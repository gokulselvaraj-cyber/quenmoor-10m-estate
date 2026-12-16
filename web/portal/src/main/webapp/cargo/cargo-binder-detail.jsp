<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-binder-detail: cargo binder when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Binder" />
</jsp:include>
<div class="qnm-page qnm-cargo-binder">
  <h1>Cargo Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Cargo ref</th>
      <th>Container count</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Remarks</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoBinder.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoBinder.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoBinder.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoBinder.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoBinder.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoBinder.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoBinder.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.statusCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoBinder.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoBinder.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoBinder.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoBinder.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-binder.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoBinder.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoBinder.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${cargoBinder.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-binder.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoBinder.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.remarks == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-binder.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
