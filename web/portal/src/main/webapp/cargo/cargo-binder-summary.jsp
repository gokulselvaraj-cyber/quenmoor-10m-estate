<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-binder-summary: cargo binder when the surveyor report arrives --%>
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
  <c:if test="${cargoBinder.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBinder.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-binder.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.cargoRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoBinder.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoBinder.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoBinder.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-binder.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBinder.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-binder.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBinder.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBinder.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-binder.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoBinder.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${cargoBinder.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoBinder.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoBinder.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoBinder.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoBinder.binderNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(cargoBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoBinder.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoBinder.cargoRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoBinder.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.statusCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBinder.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-binder.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBinder.binderNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
