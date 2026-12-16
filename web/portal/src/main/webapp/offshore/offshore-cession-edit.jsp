<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-cession-edit: offshore cession for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Cession" />
</jsp:include>
<div class="qnm-page qnm-offshore-cession">
  <h1>Offshore Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Offshore ref</th>
      <th>Voyage ref</th>
      <th>Surveyor ref</th>
      <th>Insured name</th>
      <th>Gross amount</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreCession.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreCession.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cession.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCession.effectiveDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreCession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreCession.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${offshoreCession.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cession.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCession.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCession.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-cession.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cession.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCession.insuredName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCession.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.cessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCession.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCession.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cession.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(offshoreCession.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${offshoreCession.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCession.offshoreRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreCession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreCession.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-cession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-cession.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCession.effectiveDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCession.cessionNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCession.cessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCession.cessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cession.cession-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
