<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-voyage-search: transit voyage for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Voyage" />
</jsp:include>
<div class="qnm-page qnm-transit-voyage">
  <h1>Transit Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Transit ref</th>
      <th>Approved flag</th>
      <th>Contact email</th>
      <th>Port of loading</th>
      <th>Country code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitVoyage.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitVoyage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${transitVoyage.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVoyage.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-voyage.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitVoyage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitVoyage.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-voyage.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitVoyage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitVoyage.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${transitVoyage.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitVoyage.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitVoyage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${transitVoyage.transitRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVoyage.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-voyage.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVoyage.insuredName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVoyage.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-voyage.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(transitVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitVoyage.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
