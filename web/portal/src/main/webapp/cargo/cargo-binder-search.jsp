<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-binder-search: cargo binder ahead of the audit cut-off --%>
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
  <c:if test="${cargoBinder.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-binder.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(cargoBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <c:if test="${cargoBinder.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-binder.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBinder.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-binder.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBinder.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-binder.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoBinder.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBinder.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBinder.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoBinder.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
