<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-voyage-edit: marine voyage for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Voyage" />
</jsp:include>
<div class="qnm-page qnm-marine-voyage">
  <h1>Marine Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Country code</th>
      <th>Priority</th>
      <th>Cargo class</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineVoyage.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.cargoClass == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${marineVoyage.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineVoyage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.treatyRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineVoyage.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineVoyage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineVoyage.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineVoyage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineVoyage.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineVoyage.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineVoyage.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.countryCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineVoyage.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marineVoyage.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineVoyage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineVoyage.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
