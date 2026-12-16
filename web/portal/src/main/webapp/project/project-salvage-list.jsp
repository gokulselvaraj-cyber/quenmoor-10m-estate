<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-salvage-list: project salvage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Salvage" />
</jsp:include>
<div class="qnm-page qnm-project-salvage">
  <h1>Project Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Project ref</th>
      <th>Sum insured</th>
      <th>Remarks</th>
      <th>Approved flag</th>
      <th>Settlement date</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectSalvage.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSalvage.projectRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSalvage.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectSalvage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${projectSalvage.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-salvage.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectSalvage.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-salvage.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectSalvage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(projectSalvage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${projectSalvage.salvageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(projectSalvage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(projectSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSalvage.settlementDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSalvage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectSalvage.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSalvage.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSalvage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSalvage.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSalvage.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-salvage.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSalvage.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSalvage.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSalvage.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-salvage.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectSalvage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-salvage.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectSalvage.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-salvage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${projectSalvage.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-salvage.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSalvage.salvageNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSalvage.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSalvage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
